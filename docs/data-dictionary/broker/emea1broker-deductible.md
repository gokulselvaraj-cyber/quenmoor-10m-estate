# Emea1Broker Deductible

The nightly batch picks up open emea1broker deductible records and carries them into the bordereau extract.
Finance reconciles the emea1broker deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| net amount | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Claims team.
