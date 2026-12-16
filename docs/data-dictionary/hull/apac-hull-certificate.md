# Apac Hull Certificate

Finance reconciles the apac hull certificate totals against the ledger at the end of each period.
The nightly batch picks up open apac hull certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Operations team.
