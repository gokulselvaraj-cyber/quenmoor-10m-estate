<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-cession-detail: broker cession for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Cession" />
</jsp:include>
<div class="qnm-page qnm-broker-cession">
  <h1>Broker Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Broker ref</th>
      <th>Deductible amount</th>
      <th>Remarks</th>
      <th>Container count</th>
      <th>Updated ts</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerCession.cessionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.cession-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-cession.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(brokerCession.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${brokerCession.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-cession.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerCession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${brokerCession.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerCession.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${brokerCession.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerCession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${brokerCession.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerCession.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerCession.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCession.vesselName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCession.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCession.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(brokerCession.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${brokerCession.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCession.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCession.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCession.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-cession.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCession.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-cession.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerCession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${brokerCession.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-cession.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerCession.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${brokerCession.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-cession.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerCession.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerCession.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCession.perilCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
