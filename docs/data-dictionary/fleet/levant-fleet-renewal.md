# Levant Fleet Renewal

The nightly batch picks up open levant fleet renewal records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant fleet renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 12 |
| contact email | str | 80 |
| priority | int | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Claims team.
