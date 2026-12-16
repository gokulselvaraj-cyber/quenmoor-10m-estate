# Nordic Storage Invoice

Every change to a nordic storage invoice is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic storage invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 12 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| priority | int | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
