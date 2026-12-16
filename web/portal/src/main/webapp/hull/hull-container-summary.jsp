<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-container-summary: hull container for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Container" />
</jsp:include>
<div class="qnm-page qnm-hull-container">
  <h1>Hull Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Hull ref</th>
      <th>Quantity</th>
      <th>Contact email</th>
      <th>Vessel name</th>
      <th>Gross weight kg</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullContainer.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-container.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-container.container-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullContainer.containerNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullContainer.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-container.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${hullContainer.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-container.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullContainer.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-container.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
