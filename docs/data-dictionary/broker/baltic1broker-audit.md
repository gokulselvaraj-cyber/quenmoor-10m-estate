# Baltic1Broker Audit

The nightly batch picks up open baltic1broker audit records and carries them into the bordereau extract.
The nightly batch picks up open baltic1broker audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |

Owner: Finance team.
