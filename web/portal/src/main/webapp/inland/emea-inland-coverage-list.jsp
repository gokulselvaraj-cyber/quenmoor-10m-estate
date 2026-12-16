<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-coverage-list: emea inland coverage for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Coverage" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-coverage">
  <h1>Emea Inland Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Inland ref</th>
      <th>Country code</th>
      <th>Tax amount</th>
      <th>Port of discharge</th>
      <th>Gross weight kg</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(emeaInlandCoverage.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${emeaInlandCoverage.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-coverage.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandCoverage.quantity == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCoverage.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandCoverage.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-coverage.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaInlandCoverage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandCoverage.coverageNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCoverage.coverageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandCoverage.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-coverage.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaInlandCoverage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandCoverage.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCoverage.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandCoverage.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-coverage.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandCoverage.taxAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCoverage.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaInlandCoverage.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaInlandCoverage.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandCoverage.portOfDischarge == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCoverage.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaInlandCoverage.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
