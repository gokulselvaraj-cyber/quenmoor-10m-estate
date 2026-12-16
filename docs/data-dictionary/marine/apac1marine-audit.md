# Apac1Marine Audit

Underwriting authority limits apply to the apac1marine audit; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1marine audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 16 |
| broker ref | str | 14 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| tax amount | dec | 13 |

Owner: Underwriting team.
