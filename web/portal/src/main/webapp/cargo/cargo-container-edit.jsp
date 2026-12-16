<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-container-edit: cargo container once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Container" />
</jsp:include>
<div class="qnm-page qnm-cargo-container">
  <h1>Cargo Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Cargo ref</th>
      <th>Line count</th>
      <th>Created ts</th>
      <th>Lien flag</th>
      <th>Tax amount</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoContainer.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-container.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoContainer.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-container.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoContainer.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoContainer.containerNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoContainer.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoContainer.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoContainer.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-container.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoContainer.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-container.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoContainer.grossAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoContainer.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoContainer.containerNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoContainer.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-container.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoContainer.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${cargoContainer.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-container.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoContainer.containerNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoContainer.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-container.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoContainer.reserveAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoContainer.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoContainer.containerNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoContainer.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-container.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoContainer.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoContainer.grossAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoContainer.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoContainer.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-container.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(cargoContainer.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoContainer.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(cargoContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${cargoContainer.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-container.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
