# Emea1Offshore Premium

The emea1offshore premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1offshore premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 10 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
