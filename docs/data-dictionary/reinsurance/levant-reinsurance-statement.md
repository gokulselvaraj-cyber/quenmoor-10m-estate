# Levant Reinsurance Statement

Underwriting authority limits apply to the levant reinsurance statement; amounts above the limit go to a referral queue.
The nightly batch picks up open levant reinsurance statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 10 |
| created ts | ts | 26 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Operations team.
