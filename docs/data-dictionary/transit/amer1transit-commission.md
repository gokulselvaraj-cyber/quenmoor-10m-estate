# Amer1Transit Commission

Every change to a amer1transit commission is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1transit commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| status code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
