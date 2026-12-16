<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-surveyor-summary: broker surveyor ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Surveyor" />
</jsp:include>
<div class="qnm-page qnm-broker-surveyor">
  <h1>Broker Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Broker ref</th>
      <th>Gross weight kg</th>
      <th>Rate pct</th>
      <th>Country code</th>
      <th>Cancelled flag</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerSurveyor.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-surveyor.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSurveyor.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-surveyor.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSurveyor.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSurveyor.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerSurveyor.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-surveyor.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSurveyor.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-surveyor.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSurveyor.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSurveyor.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
