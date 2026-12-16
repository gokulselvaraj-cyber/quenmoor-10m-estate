<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-surveyor-detail: fleet surveyor for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Surveyor" />
</jsp:include>
<div class="qnm-page qnm-fleet-surveyor">
  <h1>Fleet Surveyor</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Surveyor no</th>
      <th>Fleet ref</th>
      <th>Sum insured</th>
      <th>Settlement date</th>
      <th>Vessel name</th>
      <th>Priority</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetSurveyorList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.surveyorNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(fleetSurveyor.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetSurveyor.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetSurveyor.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetSurveyor.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSurveyor.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetSurveyor.fleetRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSurveyor.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetSurveyor.containerCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetSurveyor.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetSurveyor.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-surveyor.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(fleetSurveyor.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${fleetSurveyor.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-surveyor.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(fleetSurveyor.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${fleetSurveyor.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-surveyor.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorNo">Surveyor no</label>
    <input type="text" id="surveyorNo" name="surveyorNo" value="${fn:escapeXml(fleetSurveyor.surveyorNo)}" />
    <span class="hint"><fmt:message key="hint.surveyor-no" /></span>
  </div>
  <c:if test="${fleetSurveyor.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-surveyor.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
