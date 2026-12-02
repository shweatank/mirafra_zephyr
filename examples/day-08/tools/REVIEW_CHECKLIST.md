# Driver patch review

- State the trigger and the resulting behavior in one concrete example.
- Verify Devicetree binding, enabled node and source/config inclusion.
- Identify which state belongs to each device instance.
- Check locking context, buffer lifetime, cleanup and negative return values.
- Test failure and follow-up recovery through the actual driver path.
- Record target, source revision, command and the actual tests executed.
- Distinguish native/emulated evidence from physical board evidence.
- Review the final diff and remove unrelated files or generated build output.

The training repository receives the requested Day 8 materials. This checklist
does not authorize submitting patches or messages to an upstream maintainer.
