# Amer1Cargo Rate

The nightly batch picks up open amer1cargo rate records and carries them into the bordereau extract.
Every change to a amer1cargo rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
