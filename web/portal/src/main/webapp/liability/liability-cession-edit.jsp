<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-cession-edit: liability cession for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Cession" />
</jsp:include>
<div class="qnm-page qnm-liability-cession">
  <h1>Liability Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Liability ref</th>
      <th>Priority</th>
      <th>Broker ref</th>
      <th>Contact email</th>
      <th>Sum insured</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityCession.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cession.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityCession.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityCession.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${liabilityCession.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCession.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cession.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCession.netAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCession.cessionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cession.cession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityCession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCession.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCession.liabilityRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCession.netAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCession.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cession.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityCession.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCession.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCession.netAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCession.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cession.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCession.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cession.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCession.liabilityRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCession.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCession.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cession.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(liabilityCession.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${liabilityCession.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cession.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityCession.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCession.netAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCession.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-cession.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCession.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityCession.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCession.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityCession.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCession.contactEmail == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCession.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityCession.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityCession.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityCession.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cession.priority.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCession.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cession.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCession.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-cession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCession.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-cession.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityCession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
