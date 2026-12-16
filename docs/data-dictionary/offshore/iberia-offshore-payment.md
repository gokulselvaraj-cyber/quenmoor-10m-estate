# Iberia Offshore Payment

Finance reconciles the iberia offshore payment totals against the ledger at the end of each period.
The nightly batch picks up open iberia offshore payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| effective date | date | 8 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| country code | code | 2 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| created by | str | 12 |

Owner: Claims team.
