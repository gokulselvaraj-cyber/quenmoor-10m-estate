<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-surveyor-list: emea hull surveyor for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Surveyor" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-surveyor">
  <h1>Emea Hull Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Hull ref</th>
      <th>Gross weight kg</th>
      <th>Insured name</th>
      <th>Created ts</th>
      <th>Approved flag</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaHullSurveyor.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullSurveyor.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullSurveyor.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-surveyor.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullSurveyor.netAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullSurveyor.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-surveyor.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaHullSurveyor.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(emeaHullSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullSurveyor.surveyorNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.surveyorNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaHullSurveyor.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaHullSurveyor.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-surveyor.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullSurveyor.insuredName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullSurveyor.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-surveyor.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullSurveyor.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullSurveyor.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaHullSurveyor.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaHullSurveyor.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-surveyor.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaHullSurveyor.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${emeaHullSurveyor.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-surveyor.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullSurveyor.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullSurveyor.approvedFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullSurveyor.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-surveyor.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullSurveyor.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullSurveyor.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-surveyor.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaHullSurveyor.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaHullSurveyor.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-surveyor.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullSurveyor.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-surveyor.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullSurveyor.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-surveyor.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullSurveyor.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-surveyor.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullSurveyor.createdTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaHullSurveyor.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(emeaHullSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullSurveyor.surveyorNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullSurveyor.surveyorNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
