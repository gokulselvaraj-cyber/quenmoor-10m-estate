      * ==================================================================
      * COPYBOOK : INSB06XG - NORDIC1BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB06XG.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-STATUS-CODE           PIC X(3).
           05  INSB-CONTACT-EMAIL         PIC X(80).
           05  INSB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSB-SURVEYOR-REF          PIC X(12).
           05  INSB-UPDATED-TS            PIC X(26).
           05  INSB-FILLER          PIC X(20).
