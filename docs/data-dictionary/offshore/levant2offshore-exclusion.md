# Levant2Offshore Exclusion

The nightly batch picks up open levant2offshore exclusion records and carries them into the bordereau extract.
The levant2offshore exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 16 |
| created by | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| container count | int | 5 |

Owner: Claims team.
