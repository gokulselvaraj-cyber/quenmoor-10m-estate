<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-binder-list: transit binder for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Binder" />
</jsp:include>
<div class="qnm-page qnm-transit-binder">
  <h1>Transit Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Transit ref</th>
      <th>Priority</th>
      <th>Gross weight kg</th>
      <th>Line count</th>
      <th>Tax amount</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitBinder.binderNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-binder.binder-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitBinder.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-binder.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitBinder.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-binder.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitBinder.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-binder.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitBinder.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-binder.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitBinder.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-binder.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitBinder.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-binder.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitBinder.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-binder.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitBinder.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitBinder.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitBinder.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-binder.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitBinder.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBinder.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitBinder.contactEmail == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitBinder.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
