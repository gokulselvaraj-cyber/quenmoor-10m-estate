# Levant2Fleet Quote

The levant2fleet quote is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2fleet quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| effective date | date | 8 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Reinsurance team.
