# Amer Fleet Lineslip

Underwriting authority limits apply to the amer fleet lineslip; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the amer fleet lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Operations team.
