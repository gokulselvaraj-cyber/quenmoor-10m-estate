# Broker Retrocession

The nightly batch picks up open broker retrocession records and carries them into the bordereau extract.
Finance reconciles the broker retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| status code | code | 3 |
| line count | int | 5 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
