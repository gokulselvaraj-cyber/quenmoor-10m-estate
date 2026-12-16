# Levant Reinsurance Lineslip

The nightly batch picks up open levant reinsurance lineslip records and carries them into the bordereau extract.
Finance reconciles the levant reinsurance lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.
