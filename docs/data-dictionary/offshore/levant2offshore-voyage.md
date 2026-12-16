# Levant2Offshore Voyage

The nightly batch picks up open levant2offshore voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2offshore voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| created ts | ts | 26 |

Owner: Reinsurance team.
