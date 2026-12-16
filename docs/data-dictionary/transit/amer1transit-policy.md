# Amer1Transit Policy

The nightly batch picks up open amer1transit policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1transit policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| created by | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
