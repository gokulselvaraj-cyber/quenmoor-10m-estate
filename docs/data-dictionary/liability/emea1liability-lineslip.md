# Emea1Liability Lineslip

The nightly batch picks up open emea1liability lineslip records and carries them into the bordereau extract.
Finance reconciles the emea1liability lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| created by | str | 12 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
