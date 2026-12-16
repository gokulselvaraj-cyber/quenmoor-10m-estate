# Emea Broker Invoice

The nightly batch picks up open emea broker invoice records and carries them into the bordereau extract.
Every change to a emea broker invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| created by | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Underwriting team.
