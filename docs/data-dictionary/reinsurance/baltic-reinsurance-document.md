# Baltic Reinsurance Document

Every change to a baltic reinsurance document is written to the audit table with the user id and a timestamp.
Every change to a baltic reinsurance document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Claims team.
