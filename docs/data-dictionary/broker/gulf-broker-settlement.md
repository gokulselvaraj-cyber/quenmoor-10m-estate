# Gulf Broker Settlement

Every change to a gulf broker settlement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf broker settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| line count | int | 5 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
