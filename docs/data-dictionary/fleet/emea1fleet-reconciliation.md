# Emea1Fleet Reconciliation

The nightly batch picks up open emea1fleet reconciliation records and carries them into the bordereau extract.
Finance reconciles the emea1fleet reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| status code | code | 3 |
| insured name | str | 60 |
| container count | int | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| port of loading | str | 5 |

Owner: Reinsurance team.
