# Levant2Fleet Referral

The nightly batch picks up open levant2fleet referral records and carries them into the bordereau extract.
Finance reconciles the levant2fleet referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
