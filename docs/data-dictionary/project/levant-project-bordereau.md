# Levant Project Bordereau

The nightly batch picks up open levant project bordereau records and carries them into the bordereau extract.
Finance reconciles the levant project bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
