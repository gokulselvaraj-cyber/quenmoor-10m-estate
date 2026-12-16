      * ==================================================================
      * COPYBOOK : DEPP02M9 - NORDIC PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP02M9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(10).
           05  DEPP-CURRENCY-CODE         PIC X(3).
           05  DEPP-LIEN-FLAG             PIC X.
           05  DEPP-QUANTITY              PIC S9(9) COMP.
           05  DEPP-TREATY-REF            PIC X(12).
           05  DEPP-VOYAGE-REF            PIC X(16).
           05  DEPP-CONTACT-EMAIL         PIC X(80).
           05  DEPP-LINE-COUNT            PIC S9(9) COMP.
           05  DEPP-STATUS-CODE           PIC X(3).
           05  DEPP-PORT-OF-LOADING       PIC X(5).
           05  DEPP-COUNTRY-CODE          PIC X(2).
           05  DEPP-PERIL-CODE            PIC X(4).
           05  DEPP-FILLER          PIC X(25).
