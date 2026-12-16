# Emea Offshore Exclusion

Every change to a emea offshore exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea offshore exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
