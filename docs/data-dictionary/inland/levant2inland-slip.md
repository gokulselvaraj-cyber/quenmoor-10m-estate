# Levant2Inland Slip

Underwriting authority limits apply to the levant2inland slip; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2inland slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 12 |
| cargo class | code | 4 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| line count | int | 5 |
| insured name | str | 60 |
| priority | int | 3 |
| vessel name | str | 40 |
| remarks | str | 120 |
| net amount | dec | 15 |

Owner: Claims team.
