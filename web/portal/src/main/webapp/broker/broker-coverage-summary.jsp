<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-coverage-summary: broker coverage when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Coverage" />
</jsp:include>
<div class="qnm-page qnm-broker-coverage">
  <h1>Broker Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Broker ref</th>
      <th>Created by</th>
      <th>Rate pct</th>
      <th>Expiry date</th>
      <th>Cargo class</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerCoverage.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-coverage.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCoverage.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-coverage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCoverage.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-coverage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCoverage.expiryDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCoverage.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCoverage.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-coverage.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCoverage.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-coverage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCoverage.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-coverage.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCoverage.coverageNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCoverage.coverageNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="coverageNo">Coverage no</label>
    <input type="text" id="coverageNo" name="coverageNo" value="${fn:escapeXml(brokerCoverage.coverageNo)}" />
    <span class="hint"><fmt:message key="hint.coverage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerCoverage.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerCoverage.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCoverage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerCoverage.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCoverage.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
