# Levant2Storage Lineslip

The nightly batch picks up open levant2storage lineslip records and carries them into the bordereau extract.
The levant2storage lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| remarks | str | 120 |

Owner: Claims team.
