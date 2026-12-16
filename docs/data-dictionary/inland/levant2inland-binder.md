# Levant2Inland Binder

Underwriting authority limits apply to the levant2inland binder; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2inland binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 10 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Reinsurance team.
