# Emea1Storage Currency

Every change to a emea1storage currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1storage currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| container count | int | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Underwriting team.
