# Emea Fleet Bordereau

Every change to a emea fleet bordereau is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea fleet bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
