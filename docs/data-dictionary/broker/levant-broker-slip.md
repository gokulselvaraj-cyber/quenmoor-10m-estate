# Levant Broker Slip

Underwriting authority limits apply to the levant broker slip; amounts above the limit go to a referral queue.
The nightly batch picks up open levant broker slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| approved flag | bool | 1 |
| created by | str | 12 |
| updated ts | ts | 26 |
| priority | int | 3 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Operations team.
