      * ==================================================================
      * COPYBOOK : DOCI055O - EMEA1INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI055O.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(10).
           05  DOCI-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCI-TREATY-REF            PIC X(12).
           05  DOCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCI-PRIORITY              PIC S9(9) COMP.
           05  DOCI-VOYAGE-REF            PIC X(16).
           05  DOCI-STATUS-CODE           PIC X(3).
           05  DOCI-CONTACT-EMAIL         PIC X(80).
           05  DOCI-FILLER          PIC X(28).
