      * ==================================================================
      * COPYBOOK : AUDF02CK - NORDIC FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF02CK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(10).
           05  AUDF-LIEN-FLAG             PIC X.
           05  AUDF-SURVEYOR-REF          PIC X(12).
           05  AUDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDF-PORT-OF-LOADING       PIC X(5).
           05  AUDF-TREATY-REF            PIC X(12).
           05  AUDF-CONTACT-EMAIL         PIC X(80).
           05  AUDF-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDF-VOYAGE-REF            PIC X(16).
           05  AUDF-PERIL-CODE            PIC X(4).
           05  AUDF-FILLER          PIC X(36).
