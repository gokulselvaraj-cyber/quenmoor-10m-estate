      * ==================================================================
      * COPYBOOK : INCO075P - NORDIC1OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO075P.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(16).
           05  INCO-VOYAGE-REF            PIC X(16).
           05  INCO-STATUS-CODE           PIC X(3).
           05  INCO-PERIL-CODE            PIC X(4).
           05  INCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCO-REMARKS               PIC X(120).
           05  INCO-BROKER-REF            PIC X(14).
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-CONTACT-EMAIL         PIC X(80).
           05  INCO-FILLER          PIC X(29).
