<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-instalment-search: storage instalment for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Instalment" />
</jsp:include>
<div class="qnm-page qnm-storage-instalment">
  <h1>Storage Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Storage ref</th>
      <th>Country code</th>
      <th>Port of discharge</th>
      <th>Insured name</th>
      <th>Reserve amount</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageInstalment.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${storageInstalment.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-instalment.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(storageInstalment.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${storageInstalment.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-instalment.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInstalment.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInstalment.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInstalment.storageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInstalment.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInstalment.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-instalment.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(storageInstalment.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${storageInstalment.storageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInstalment.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInstalment.remarks == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInstalment.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInstalment.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInstalment.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInstalment.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-instalment.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageInstalment.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageInstalment.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInstalment.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(storageInstalment.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${storageInstalment.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-instalment.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInstalment.surveyorRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInstalment.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInstalment.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-instalment.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(storageInstalment.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageInstalment.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageInstalment.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
