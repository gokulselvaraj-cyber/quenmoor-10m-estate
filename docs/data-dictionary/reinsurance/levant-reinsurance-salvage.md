# Levant Reinsurance Salvage

Finance reconciles the levant reinsurance salvage totals against the ledger at the end of each period.
The nightly batch picks up open levant reinsurance salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 12 |
| vessel name | str | 40 |
| priority | int | 3 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
