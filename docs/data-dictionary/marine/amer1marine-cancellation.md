# Amer1Marine Cancellation

The amer1marine cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1marine cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| effective date | date | 8 |
| line count | int | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
