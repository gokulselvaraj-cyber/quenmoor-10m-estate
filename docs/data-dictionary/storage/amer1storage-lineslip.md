# Amer1Storage Lineslip

Every change to a amer1storage lineslip is written to the audit table with the user id and a timestamp.
Every change to a amer1storage lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 10 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| peril code | code | 4 |
| insured name | str | 60 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Underwriting team.
