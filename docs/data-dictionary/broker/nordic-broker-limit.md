# Nordic Broker Limit

Every change to a nordic broker limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic broker limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
