<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-container-list: emea liability container ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Container" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-container">
  <h1>Emea Liability Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Liability ref</th>
      <th>Gross weight kg</th>
      <th>Approved flag</th>
      <th>Updated ts</th>
      <th>Broker ref</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaLiabilityContainer.containerNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityContainer.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-container.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.containerNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-container.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(emeaLiabilityContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:if test="${emeaLiabilityContainer.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.containerNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-container.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-container.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaLiabilityContainer.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityContainer.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityContainer.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityContainer.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityContainer.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityContainer.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityContainer.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityContainer.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-container.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaLiabilityContainer.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaLiabilityContainer.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaLiabilityContainer.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-container.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(emeaLiabilityContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaLiabilityContainer.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaLiabilityContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-container.container-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaLiabilityContainer.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaLiabilityContainer.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaLiabilityContainer.containerNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-container.container-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaLiabilityContainer.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaLiabilityContainer.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaLiabilityContainer.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaLiabilityContainer.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-container.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-container.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-container.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityContainer.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-container.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityContainer.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityContainer.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
