<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-inspection-edit: offshore inspection so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Inspection" />
</jsp:include>
<div class="qnm-page qnm-offshore-inspection">
  <h1>Offshore Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Offshore ref</th>
      <th>Status code</th>
      <th>Line count</th>
      <th>Port of loading</th>
      <th>Country code</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreInspection.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-inspection.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.inspectionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInspection.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-inspection.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreInspection.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInspection.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInspection.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-inspection.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
