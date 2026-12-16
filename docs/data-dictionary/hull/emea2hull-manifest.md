# Emea2Hull Manifest

The nightly batch picks up open emea2hull manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2hull manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| effective date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Finance team.
