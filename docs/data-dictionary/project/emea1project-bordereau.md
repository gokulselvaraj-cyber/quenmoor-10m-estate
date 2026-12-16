# Emea1Project Bordereau

Every change to a emea1project bordereau is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1project bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 12 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| line count | int | 5 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Operations team.
