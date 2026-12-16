# Emea2Marine Renewal

The emea2marine renewal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2marine renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 16 |
| peril code | code | 4 |
| port of loading | str | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| remarks | str | 120 |

Owner: Claims team.
