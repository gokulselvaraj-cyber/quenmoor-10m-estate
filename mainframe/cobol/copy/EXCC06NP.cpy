      * ==================================================================
      * COPYBOOK : EXCC06NP - AMER1CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC06NP.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(16).
           05  EXCC-CURRENCY-CODE         PIC X(3).
           05  EXCC-CONTACT-EMAIL         PIC X(80).
           05  EXCC-SURVEYOR-REF          PIC X(12).
           05  EXCC-VESSEL-NAME           PIC X(40).
           05  EXCC-TREATY-REF            PIC X(12).
           05  EXCC-INSURED-NAME          PIC X(60).
           05  EXCC-LIEN-FLAG             PIC X.
           05  EXCC-FILLER          PIC X(29).
