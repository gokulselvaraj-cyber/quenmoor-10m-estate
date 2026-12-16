# Gulf1Cargo Payment

Every change to a gulf1cargo payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1cargo payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Reinsurance team.
