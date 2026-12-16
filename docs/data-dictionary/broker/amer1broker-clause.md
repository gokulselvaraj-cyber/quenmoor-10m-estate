# Amer1Broker Clause

The nightly batch picks up open amer1broker clause records and carries them into the bordereau extract.
Finance reconciles the amer1broker clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Underwriting team.
