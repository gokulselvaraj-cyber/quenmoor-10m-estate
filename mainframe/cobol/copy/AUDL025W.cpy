      * ==================================================================
      * COPYBOOK : AUDL025W - AMER LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL025W.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(12).
           05  AUDL-LIEN-FLAG             PIC X.
           05  AUDL-CARGO-CLASS           PIC X(4).
           05  AUDL-REMARKS               PIC X(120).
           05  AUDL-CURRENCY-CODE         PIC X(3).
           05  AUDL-INSURED-NAME          PIC X(60).
           05  AUDL-CONTACT-EMAIL         PIC X(80).
           05  AUDL-VOYAGE-REF            PIC X(16).
           05  AUDL-PORT-OF-LOADING       PIC X(5).
           05  AUDL-CANCELLED-FLAG        PIC X.
           05  AUDL-FILLER          PIC X(36).
