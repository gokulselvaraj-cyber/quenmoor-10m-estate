# Emea2Transit Journal

Underwriting authority limits apply to the emea2transit journal; amounts above the limit go to a referral queue.
The emea2transit journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
