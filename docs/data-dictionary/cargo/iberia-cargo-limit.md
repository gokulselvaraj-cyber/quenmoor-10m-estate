# Iberia Cargo Limit

The nightly batch picks up open iberia cargo limit records and carries them into the bordereau extract.
Finance reconciles the iberia cargo limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| container count | int | 5 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Claims team.
