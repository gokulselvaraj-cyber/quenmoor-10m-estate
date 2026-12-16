# Baltic Broker Excess

Every change to a baltic broker excess is written to the audit table with the user id and a timestamp.
Every change to a baltic broker excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
