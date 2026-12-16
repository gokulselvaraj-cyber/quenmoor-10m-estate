<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-journal-summary: cargo journal when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Journal" />
</jsp:include>
<div class="qnm-page qnm-cargo-journal">
  <h1>Cargo Journal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Journal no</th>
      <th>Cargo ref</th>
      <th>Vessel name</th>
      <th>Treaty ref</th>
      <th>Cancelled flag</th>
      <th>Cargo class</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoJournalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.journalNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${cargoJournal.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoJournal.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoJournal.journalNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.journal-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoJournal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoJournal.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoJournal.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoJournal.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${cargoJournal.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-journal.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoJournal.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${cargoJournal.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-journal.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoJournal.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoJournal.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoJournal.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoJournal.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoJournal.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoJournal.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoJournal.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-journal.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.journalNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-journal.journal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoJournal.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${cargoJournal.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-journal.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoJournal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${cargoJournal.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-journal.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-journal.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoJournal.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(cargoJournal.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${cargoJournal.journalNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-journal.journal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoJournal.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoJournal.netAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoJournal.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoJournal.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-journal.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoJournal.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoJournal.journalNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-journal.journal-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoJournal.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-journal.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoJournal.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoJournal.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
