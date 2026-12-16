<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-reserve-list: emea project reserve for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Reserve" />
</jsp:include>
<div class="qnm-page qnm-emea-project-reserve">
  <h1>Emea Project Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Project ref</th>
      <th>Contact email</th>
      <th>Treaty ref</th>
      <th>Rate pct</th>
      <th>Insured name</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaProjectReserve.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-reserve.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectReserve.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-reserve.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectReserve.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectReserve.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-reserve.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectReserve.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectReserve.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectReserve.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaProjectReserve.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaProjectReserve.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectReserve.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectReserve.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectReserve.taxAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectReserve.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaProjectReserve.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaProjectReserve.reserveNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaProjectReserve.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectReserve.projectRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectReserve.projectRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
