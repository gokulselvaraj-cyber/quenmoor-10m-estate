<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-route-search: project route for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Route" />
</jsp:include>
<div class="qnm-page qnm-project-route">
  <h1>Project Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Project ref</th>
      <th>Deductible amount</th>
      <th>Gross weight kg</th>
      <th>Gross amount</th>
      <th>Remarks</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectRoute.routeNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-route.route-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectRoute.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-route.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRoute.routeNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRoute.routeNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-route.route-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRoute.routeNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRoute.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-route.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${projectRoute.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-route.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(projectRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRoute.grossWeightKg == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRoute.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRoute.routeNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-route.route-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRoute.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(projectRoute.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRoute.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectRoute.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRoute.taxAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRoute.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-route.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRoute.projectRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectRoute.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(projectRoute.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
