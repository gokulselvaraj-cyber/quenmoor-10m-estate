# Apac Broker Salvage

The nightly batch picks up open apac broker salvage records and carries them into the bordereau extract.
The nightly batch picks up open apac broker salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| broker ref | str | 10 |
| settlement date | date | 8 |
| effective date | date | 8 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |

Owner: Operations team.
