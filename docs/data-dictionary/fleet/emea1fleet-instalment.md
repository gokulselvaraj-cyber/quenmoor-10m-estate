# Emea1Fleet Instalment

Every change to a emea1fleet instalment is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1fleet instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |

Owner: Underwriting team.
