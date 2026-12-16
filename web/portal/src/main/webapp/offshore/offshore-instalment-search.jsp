<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-instalment-search: offshore instalment for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Instalment" />
</jsp:include>
<div class="qnm-page qnm-offshore-instalment">
  <h1>Offshore Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Offshore ref</th>
      <th>Insured name</th>
      <th>Updated ts</th>
      <th>Created ts</th>
      <th>Reserve amount</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreInstalment.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-instalment.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreInstalment.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${offshoreInstalment.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-instalment.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInstalment.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-instalment.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInstalment.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-instalment.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInstalment.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-instalment.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInstalment.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-instalment.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreInstalment.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-instalment.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreInstalment.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreInstalment.contactEmail == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreInstalment.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreInstalment.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-instalment.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
