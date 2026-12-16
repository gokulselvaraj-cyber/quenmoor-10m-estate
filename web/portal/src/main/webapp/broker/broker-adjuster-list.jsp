<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-adjuster-list: broker adjuster once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Adjuster" />
</jsp:include>
<div class="qnm-page qnm-broker-adjuster">
  <h1>Broker Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Broker ref</th>
      <th>Created ts</th>
      <th>Status code</th>
      <th>Lien flag</th>
      <th>Gross amount</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerAdjuster.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerAdjuster.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${brokerAdjuster.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-adjuster.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAdjuster.adjusterNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAdjuster.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAdjuster.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-adjuster.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAdjuster.adjusterNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAdjuster.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAdjuster.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAdjuster.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-adjuster.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAdjuster.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-adjuster.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAdjuster.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-adjuster.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerAdjuster.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAdjuster.brokerRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAdjuster.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAdjuster.adjusterNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAdjuster.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-adjuster.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAdjuster.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-adjuster.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAdjuster.adjusterNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerAdjuster.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerAdjuster.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerAdjuster.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${brokerAdjuster.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-adjuster.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAdjuster.adjusterNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerAdjuster.grossAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAdjuster.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(brokerAdjuster.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${brokerAdjuster.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-adjuster.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerAdjuster.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(brokerAdjuster.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerAdjuster.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
