# Baltic1Broker Invoice

Every change to a baltic1broker invoice is written to the audit table with the user id and a timestamp.
Every change to a baltic1broker invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 10 |
| port of loading | str | 5 |
| contact email | str | 80 |
| insured name | str | 60 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Finance team.
