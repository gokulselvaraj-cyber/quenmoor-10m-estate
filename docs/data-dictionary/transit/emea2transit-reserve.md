# Emea2Transit Reserve

Every change to a emea2transit reserve is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2transit reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Operations team.
