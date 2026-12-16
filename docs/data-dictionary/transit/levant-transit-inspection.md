# Levant Transit Inspection

The levant transit inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant transit inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 10 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| quantity | int | 9 |
| effective date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
