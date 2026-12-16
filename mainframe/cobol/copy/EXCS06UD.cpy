      * ==================================================================
      * COPYBOOK : EXCS06UD - NORDIC1STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS06UD.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCS-SURVEYOR-REF          PIC X(12).
           05  EXCS-CARGO-CLASS           PIC X(4).
           05  EXCS-CONTACT-EMAIL         PIC X(80).
           05  EXCS-BROKER-REF            PIC X(14).
           05  EXCS-LIEN-FLAG             PIC X.
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-VOYAGE-REF            PIC X(16).
           05  EXCS-FILLER          PIC X(29).
