<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-cancellation-list: emea liability cancellation for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Cancellation" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-cancellation">
  <h1>Emea Liability Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Liability ref</th>
      <th>Lien flag</th>
      <th>Broker ref</th>
      <th>Port of loading</th>
      <th>Container count</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaLiabilityCancellation.cancellationNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCancellation.cancellationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaLiabilityCancellation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaLiabilityCancellation.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-cancellation.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCancellation.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-cancellation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCancellation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-cancellation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCancellation.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-cancellation.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCancellation.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-cancellation.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCancellation.cancellationNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCancellation.cancellationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaLiabilityCancellation.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaLiabilityCancellation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityCancellation.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCancellation.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityCancellation.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-cancellation.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCancellation.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCancellation.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(emeaLiabilityCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:if test="${emeaLiabilityCancellation.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-cancellation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCancellation.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-cancellation.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCancellation.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCancellation.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaLiabilityCancellation.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaLiabilityCancellation.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-cancellation.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCancellation.expiryDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCancellation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityCancellation.cancellationNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityCancellation.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-cancellation.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaLiabilityCancellation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaLiabilityCancellation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaLiabilityCancellation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${emeaLiabilityCancellation.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-cancellation.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaLiabilityCancellation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaLiabilityCancellation.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-cancellation.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaLiabilityCancellation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityCancellation.expiryDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCancellation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityCancellation.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-cancellation.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityCancellation.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityCancellation.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
