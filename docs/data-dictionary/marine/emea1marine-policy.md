# Emea1Marine Policy

The emea1marine policy is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1marine policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 12 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| country code | code | 2 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| container count | int | 5 |

Owner: Reinsurance team.
