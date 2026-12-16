# Emea2Offshore Statement

The nightly batch picks up open emea2offshore statement records and carries them into the bordereau extract.
The emea2offshore statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 10 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| country code | code | 2 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
