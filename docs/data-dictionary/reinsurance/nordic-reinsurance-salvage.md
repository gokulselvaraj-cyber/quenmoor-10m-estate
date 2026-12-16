# Nordic Reinsurance Salvage

Every change to a nordic reinsurance salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic reinsurance salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| cargo class | code | 4 |
| net amount | dec | 15 |

Owner: Finance team.
