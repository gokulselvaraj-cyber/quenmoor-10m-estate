      * ==================================================================
      * COPYBOOK : INSB01XG - AMER BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB01XG.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-REMARKS               PIC X(120).
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-EFFECTIVE-DATE        PIC 9(8).
           05  INSB-EFFECTIVE-DATE-R REDEFINES INSB-EFFECTIVE-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-COUNTRY-CODE          PIC X(2).
           05  INSB-CARGO-CLASS           PIC X(4).
           05  INSB-CONTACT-EMAIL         PIC X(80).
           05  INSB-VESSEL-NAME           PIC X(40).
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-SURVEYOR-REF          PIC X(12).
           05  INSB-FILLER          PIC X(20).
