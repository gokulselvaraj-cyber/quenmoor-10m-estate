# Iberia Transit Journal

Finance reconciles the iberia transit journal totals against the ledger at the end of each period.
The nightly batch picks up open iberia transit journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| container count | int | 5 |

Owner: Underwriting team.
