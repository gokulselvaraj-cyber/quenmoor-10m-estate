# Offshore Incident

Every change to a offshore incident is written to the audit table with the user id and a timestamp.
Finance reconciles the offshore incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 16 |
| lien flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Underwriting team.
