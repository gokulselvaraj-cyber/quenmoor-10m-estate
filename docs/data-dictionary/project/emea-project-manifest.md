# Emea Project Manifest

Underwriting authority limits apply to the emea project manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open emea project manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 10 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Underwriting team.
