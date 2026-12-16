# Amer1Marine Lineslip

Every change to a amer1marine lineslip is written to the audit table with the user id and a timestamp.
Every change to a amer1marine lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| container count | int | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Underwriting team.
