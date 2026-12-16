# Emea Transit Condition

The nightly batch picks up open emea transit condition records and carries them into the bordereau extract.
Finance reconciles the emea transit condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |

Owner: Finance team.
