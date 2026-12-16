# Emea1Fleet Invoice

The emea1fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.
The emea1fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| effective date | date | 8 |
| line count | int | 5 |
| priority | int | 3 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Underwriting team.
