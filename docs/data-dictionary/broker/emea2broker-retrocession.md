# Emea2Broker Retrocession

The emea2broker retrocession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2broker retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
