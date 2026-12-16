# Baltic Marine Audit

Every change to a baltic marine audit is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic marine audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| peril code | code | 4 |
| container count | int | 5 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Operations team.
