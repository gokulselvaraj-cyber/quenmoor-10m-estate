<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-currency-edit: liability currency for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Currency" />
</jsp:include>
<div class="qnm-page qnm-liability-currency">
  <h1>Liability Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Liability ref</th>
      <th>Gross amount</th>
      <th>Created by</th>
      <th>Status code</th>
      <th>Currency code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityCurrency.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCurrency.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCurrency.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-currency.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCurrency.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-currency.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityCurrency.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityCurrency.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCurrency.cargoClass == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCurrency.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityCurrency.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${liabilityCurrency.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-currency.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityCurrency.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCurrency.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCurrency.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCurrency.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-currency.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCurrency.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-currency.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityCurrency.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCurrency.currencyCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCurrency.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCurrency.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-currency.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCurrency.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-currency.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCurrency.contactEmail == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCurrency.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCurrency.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCurrency.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCurrency.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-currency.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
