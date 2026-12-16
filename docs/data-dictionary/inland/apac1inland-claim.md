# Apac1Inland Claim

Every change to a apac1inland claim is written to the audit table with the user id and a timestamp.
The apac1inland claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 10 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created by | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
