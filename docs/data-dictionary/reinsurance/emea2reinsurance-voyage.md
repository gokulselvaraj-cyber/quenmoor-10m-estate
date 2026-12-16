# Emea2Reinsurance Voyage

The nightly batch picks up open emea2reinsurance voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2reinsurance voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 12 |
| vessel name | str | 40 |
| remarks | str | 120 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| country code | code | 2 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
