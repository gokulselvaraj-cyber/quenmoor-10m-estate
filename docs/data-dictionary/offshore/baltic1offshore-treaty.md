# Baltic1Offshore Treaty

Underwriting authority limits apply to the baltic1offshore treaty; amounts above the limit go to a referral queue.
The baltic1offshore treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |

Owner: Underwriting team.
