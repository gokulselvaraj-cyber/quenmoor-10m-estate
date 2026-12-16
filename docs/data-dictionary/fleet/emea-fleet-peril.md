# Emea Fleet Peril

Finance reconciles the emea fleet peril totals against the ledger at the end of each period.
The nightly batch picks up open emea fleet peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 12 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| created by | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
