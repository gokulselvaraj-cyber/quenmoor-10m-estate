# Apac1Inland Exposure

The apac1inland exposure is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1inland exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 16 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
