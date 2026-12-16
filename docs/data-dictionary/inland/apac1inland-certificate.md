# Apac1Inland Certificate

Every change to a apac1inland certificate is written to the audit table with the user id and a timestamp.
Every change to a apac1inland certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| line count | int | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| remarks | str | 120 |
| country code | code | 2 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
