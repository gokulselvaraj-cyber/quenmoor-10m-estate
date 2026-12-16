      * ==================================================================
      * COPYBOOK : AUDP04W8 - LEVANT PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP04W8.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(12).
           05  AUDP-QUANTITY              PIC S9(9) COMP.
           05  AUDP-STATUS-CODE           PIC X(3).
           05  AUDP-BROKER-REF            PIC X(14).
           05  AUDP-REMARKS               PIC X(120).
           05  AUDP-VOYAGE-REF            PIC X(16).
           05  AUDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDP-PORT-OF-LOADING       PIC X(5).
           05  AUDP-FILLER          PIC X(24).
