# Emea2Marine Journal

The nightly batch picks up open emea2marine journal records and carries them into the bordereau extract.
Finance reconciles the emea2marine journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 10 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| priority | int | 3 |
| remarks | str | 120 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| line count | int | 5 |
| expiry date | date | 8 |
| approved flag | bool | 1 |

Owner: Finance team.
