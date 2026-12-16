<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-container-list: broker container for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Container" />
</jsp:include>
<div class="qnm-page qnm-broker-container">
  <h1>Broker Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Broker ref</th>
      <th>Contact email</th>
      <th>Rate pct</th>
      <th>Expiry date</th>
      <th>Insured name</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerContainer.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-container.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerContainer.containerNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerContainer.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-container.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerContainer.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerContainer.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerContainer.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerContainer.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerContainer.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-container.priority.notice" />
    </div>
  </c:if>
  <c:if test="${brokerContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-container.container-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(brokerContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerContainer.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerContainer.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${brokerContainer.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-container.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(brokerContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerContainer.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerContainer.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(brokerContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerContainer.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerContainer.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerContainer.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-container.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(brokerContainer.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${brokerContainer.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-container.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerContainer.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-container.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerContainer.cargoClass == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerContainer.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerContainer.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerContainer.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerContainer.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerContainer.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerContainer.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-container.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerContainer.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerContainer.priority}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
