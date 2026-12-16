# Amer Storage Commission

Every change to a amer storage commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer storage commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| line count | int | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| tax amount | dec | 13 |

Owner: Underwriting team.
