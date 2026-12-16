# Emea2Fleet Renewal

Finance reconciles the emea2fleet renewal totals against the ledger at the end of each period.
The nightly batch picks up open emea2fleet renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| created by | str | 12 |
| priority | int | 3 |
| line count | int | 5 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
