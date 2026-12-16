# Iberia1Offshore Bordereau

The iberia1offshore bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1offshore bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| created by | str | 12 |

Owner: Reinsurance team.
