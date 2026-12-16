# Emea2Fleet Carrier

Every change to a emea2fleet carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2fleet carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 16 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Finance team.
