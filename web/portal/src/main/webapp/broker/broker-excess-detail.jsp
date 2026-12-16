<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-excess-detail: broker excess for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Excess" />
</jsp:include>
<div class="qnm-page qnm-broker-excess">
  <h1>Broker Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Broker ref</th>
      <th>Deductible amount</th>
      <th>Created ts</th>
      <th>Net amount</th>
      <th>Contact email</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerExcess.createdTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExcess.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExcess.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-excess.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerExcess.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="excessNo">Excess no</label>
    <input type="text" id="excessNo" name="excessNo" value="${fn:escapeXml(brokerExcess.excessNo)}" />
    <span class="hint"><fmt:message key="hint.excess-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerExcess.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerExcess.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-excess.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExcess.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExcess.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExcess.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-excess.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExcess.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-excess.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerExcess.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerExcess.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${brokerExcess.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-excess.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerExcess.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerExcess.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${brokerExcess.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-excess.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExcess.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-excess.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExcess.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-excess.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(brokerExcess.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerExcess.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${brokerExcess.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-excess.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExcess.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-excess.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExcess.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExcess.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExcess.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-excess.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerExcess.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${brokerExcess.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-excess.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExcess.excessNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-excess.excess-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExcess.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExcess.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExcess.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-excess.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerExcess.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerExcess.brokerRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExcess.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerExcess.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerExcess.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
