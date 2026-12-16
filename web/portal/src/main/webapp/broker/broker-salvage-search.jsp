<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-salvage-search: broker salvage for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Salvage" />
</jsp:include>
<div class="qnm-page qnm-broker-salvage">
  <h1>Broker Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Broker ref</th>
      <th>Peril code</th>
      <th>Effective date</th>
      <th>Line count</th>
      <th>Country code</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerSalvage.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-salvage.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(brokerSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <c:if test="${brokerSalvage.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-salvage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSalvage.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-salvage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSalvage.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-salvage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSalvage.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerSalvage.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerSalvage.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-salvage.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(brokerSalvage.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${brokerSalvage.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-salvage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSalvage.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-salvage.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerSalvage.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerSalvage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${brokerSalvage.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-salvage.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSalvage.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-salvage.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSalvage.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerSalvage.treatyRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerSalvage.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-salvage.priority.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSalvage.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-salvage.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(brokerSalvage.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerSalvage.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(brokerSalvage.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerSalvage.salvageNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.salvageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerSalvage.salvageNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSalvage.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-salvage.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSalvage.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-salvage.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(brokerSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <c:if test="${brokerSalvage.salvageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSalvage.perilCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(brokerSalvage.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${brokerSalvage.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-salvage.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSalvage.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerSalvage.salvageNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.salvageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerSalvage.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSalvage.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
