# Iberia Fleet Insured

The iberia fleet insured is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia fleet insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 12 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| country code | code | 2 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Reinsurance team.
