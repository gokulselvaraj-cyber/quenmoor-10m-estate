# Levant Hull Currency

Every change to a levant hull currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant hull currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| currency code | code | 3 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Reinsurance team.
