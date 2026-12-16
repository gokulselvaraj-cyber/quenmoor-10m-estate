# Apac Fleet Exposure

The nightly batch picks up open apac fleet exposure records and carries them into the bordereau extract.
The apac fleet exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 10 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| contact email | str | 80 |

Owner: Claims team.
