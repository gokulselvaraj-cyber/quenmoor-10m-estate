# Emea1Liability Payment

Every change to a emea1liability payment is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1liability payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Reinsurance team.
