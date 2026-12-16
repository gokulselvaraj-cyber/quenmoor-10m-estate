# Emea2Hull Treaty

The nightly batch picks up open emea2hull treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2hull treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| line count | int | 5 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
