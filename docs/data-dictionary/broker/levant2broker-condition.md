# Levant2Broker Condition

The nightly batch picks up open levant2broker condition records and carries them into the bordereau extract.
The levant2broker condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| lien flag | bool | 1 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |

Owner: Claims team.
