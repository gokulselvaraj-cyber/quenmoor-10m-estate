<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-bordereau-edit: hull bordereau ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Bordereau" />
</jsp:include>
<div class="qnm-page qnm-hull-bordereau">
  <h1>Hull Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Hull ref</th>
      <th>Quantity</th>
      <th>Country code</th>
      <th>Cancelled flag</th>
      <th>Contact email</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullBordereau.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-bordereau.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-bordereau.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullBordereau.quantity == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullBordereau.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullBordereau.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-bordereau.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-bordereau.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullBordereau.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
