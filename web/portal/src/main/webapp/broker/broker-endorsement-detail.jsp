<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-endorsement-detail: broker endorsement so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Endorsement" />
</jsp:include>
<div class="qnm-page qnm-broker-endorsement">
  <h1>Broker Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Broker ref</th>
      <th>Effective date</th>
      <th>Currency code</th>
      <th>Gross amount</th>
      <th>Created ts</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerEndorsement.effectiveDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerEndorsement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(brokerEndorsement.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerEndorsement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${brokerEndorsement.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-endorsement.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerEndorsement.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="endorsementNo">Endorsement no</label>
    <input type="text" id="endorsementNo" name="endorsementNo" value="${fn:escapeXml(brokerEndorsement.endorsementNo)}" />
    <span class="hint"><fmt:message key="hint.endorsement-no" /></span>
  </div>
  <c:if test="${brokerEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerEndorsement.grossAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerEndorsement.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerEndorsement.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-endorsement.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerEndorsement.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerEndorsement.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(brokerEndorsement.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${brokerEndorsement.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerEndorsement.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-endorsement.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerEndorsement.updatedTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerEndorsement.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerEndorsement.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-endorsement.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerEndorsement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${brokerEndorsement.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-endorsement.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerEndorsement.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerEndorsement.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-endorsement.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerEndorsement.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-endorsement.quantity.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
