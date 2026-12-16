<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-exclusion-detail: broker exclusion for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Exclusion" />
</jsp:include>
<div class="qnm-page qnm-broker-exclusion">
  <h1>Broker Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Broker ref</th>
      <th>Contact email</th>
      <th>Currency code</th>
      <th>Updated ts</th>
      <th>Peril code</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerExclusion.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${brokerExclusion.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exclusion.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(brokerExclusion.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerExclusion.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerExclusion.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExclusion.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(brokerExclusion.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(brokerExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${brokerExclusion.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-exclusion.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exclusion.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exclusion.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerExclusion.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerExclusion.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerExclusion.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerExclusion.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerExclusion.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerExclusion.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerExclusion.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerExclusion.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-exclusion.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerExclusion.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-exclusion.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerExclusion.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
