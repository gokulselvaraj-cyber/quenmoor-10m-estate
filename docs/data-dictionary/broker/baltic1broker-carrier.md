# Baltic1Broker Carrier

Every change to a baltic1broker carrier is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1broker carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| line count | int | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
