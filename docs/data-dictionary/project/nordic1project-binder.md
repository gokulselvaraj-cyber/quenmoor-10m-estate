# Nordic1Project Binder

The nordic1project binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1project binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| container count | int | 5 |

Owner: Underwriting team.
